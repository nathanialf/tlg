/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"
#include "tlg_game_hash00c6a3b0.h"

/* _ZN14Object016ae088D1Ev, the complete destructor (tlg_game_object016ae088.h):
 * FUN_007ec5a0 gives the pool up and empties the list, then the members'
 * destructors run, last first, and the base's. FUN_007ec6e0, slot 1, is
 * the deleting one. */
// NONMATCHING: written to the depth the deleting destructor needs (4267 bytes in the base): every
// member with a teardown declared in order; the locked table's entry name copied and dropped
// before the pool's lock (0x7ebec8 to 0x7ebf08) is not written; not compared
Object016ae088::~Object016ae088()
{
    FUN_007ec5a0(this);
}

/* derived names: FUN_007f3430: a name put into the locked table under a
 * key: lookup3's hash of the key (FUN_00c6a3b0 from the state 0xdeadbeef
 * three times, then the final mix) picks one of the 128 buckets; an entry
 * of that hash and key takes the name under the lock and is moved to the
 * bucket's head; otherwise the key is copied from the table's first heap,
 * an entry taken from the pool holds the copy, the hash and the name, and
 * is put at the bucket's tail under the lock, the count raised after it */
// NONMATCHING: 1692 bytes for 1714, 20/424, in a mini with leaf_0139e0d0.cpp (round 1790B): the
// blocks and their order are the base's; left: (1) the wait loops of the three locks lack the
// base's `pushfq; pop rax; push rax; popfq` after the exchange (D88, the OPEN class at
// compareAndSwap, tlg_game_node.h): no row can come before that class closes; (2) the frame is
// 0x10 larger: the base gives the hash state and the wait's event one slot ([rbp-0x68]), here the
// state's lifetime runs to the end (lead: one inline string hash over the four sites that write
// the state out, leaf_00534330, leaf_009062e0, leaf_00d84ba0 and this); (3) registers: the base
// keeps the table in r13, the key in r12, the hash in r14 and spills the name at the entry.
void FUN_007f3430(Table016ae088 *table, const char *key, const Name &name)
{
    if (!key)
        return;
    HashState00c6a3b0 state;
    state.a = state.b = state.c = 0xdeadbeef;
    FUN_00c6a3b0(&state, reinterpret_cast<const u32 *>(key), strlen(key));
    const u32 hash = finalHash(state);
    const u32 bucket = hash & 127;
    Entry016ae088 *previous = 0;
    Entry016ae088 *entry;
    for (entry = table->buckets[bucket]; entry; entry = entry->next) {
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
        table->lock.lock();
        entry->name = name;
        if (previous) {
            previous->next = entry->next;
            entry->next = table->buckets[bucket];
            table->buckets[bucket] = entry;
        }
        table->lock.unlock();
        return;
    }
    char *copy;
    {
        ThreadHeapScope05943280 scope(D_5943280[0]);
        const u32 length = strlen(key);
        copy = strcpy(static_cast<char *>(allocateBlock(length + 1, 0x20)), key);
    }
    if (!copy)
        return;
    entry = table->pool.allocate();
    entry->key = copy;
    entry->hash = hash;
    entry->name = name;
    entry->next = 0;
    table->lock.lock();
    if (previous)
        previous->next = entry;
    else
        table->buckets[bucket] = entry;
    table->lock.unlock();
    ++table->count;
}

/* FUN_007eab50: the constructor: the base's (colour 0xffe0c0a0, group 9,
 * id 0x9a), the members empty, the two skins' models and skeletons and the
 * three characters' names set, then the three characters' stands put into
 * the locked table, and the pool made with its bit 1 cleared when it was
 * made (0x7eb4af) */
// NONMATCHING: 476/522, 2455 bytes (the base's size), in a mini with leaf_0139e0d0.cpp (round
// 1790B, FUN_007f3430's body above: each stand's name is now kept in r15 across the call, as in the
// base). Left: the two addresses of `this` the calls use are formed one block early: `lea r14,
// [rbx+0x570]` before the test that releases the "Arico" temporary (base 0x7eb34e, after it), so
// that temporary takes r15 for the base's r14, and `add rbx, 0x2e98` before the third stand's name
// is made (base 0x7eb4a1, after its release). Both GEPs are the members' initialisers' (one value
// from the entry block, IR of the mini): where greedy splits and rematerialises them is the
// allocator's; no source form found.
Object016ae088::Object016ae088(const Name &name)
    : Object016c81c0(name, 0xffe0c0a0, 9, 0x9a), name98("PhysicsRelation", false),
      name9c("default", false), unknown568(0), unknown2e00(1), unknown2e04(0), unknown2e78()
{
    name2e0c = Name("game/objects/chara/skin/condorA/condorE_model");
    name2e24 = Name("game/objects/chara/skin/condorA/condorE_skeleton");
    name2e10 = Name("game/objects/chara/skin/soldierA/soldierA_model");
    name2e28 = Name("game/objects/chara/skin/soldierA/soldierA_skeleton");
    name2e38 = Name("Player");
    name2e3c = Name("Condor");
    name2e40 = Name("Arico");
    FUN_007f3430(&table570, name2e38.string(), Name("B_stand"));
    FUN_007f3430(&table570, name2e3c.string(), Name("c_stand"));
    FUN_007f3430(&table570, name2e40.string(), Name("c_stand"));
    if (pool2e98.make(0, 0))
        pool2e98.get()->flags &= ~2;
}
