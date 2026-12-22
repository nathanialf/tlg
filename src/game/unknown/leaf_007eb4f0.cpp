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
// NONMATCHING: 1743 bytes for 1714, 32/428, single unit and in a mini with leaf_0139e0d0.cpp
// (round 2028S; round 1790B measured 1692 bytes, 20/424, under the compiler of then). The blocks
// and their order are the base's. The key's hash is now hashString() (tlg_game_hash00c6a3b0.h): the
// state lives in the helper alone and shares its slot with a wait's event, as the base's
// ([rbp-0x68]); the frame is now 0x88 against the base's 0x98. Left: registers: the base keeps
// the table in r13, the key in r12, the hash in r14 and spills the name at the entry (here the
// table in rcx, the key in r13 at 0x7f3444..0x7f344e).
void FUN_007f3430(Table016ae088 *table, const char *key, const Name &name)
{
    if (!key)
        return;
    const u32 hash = hashString(key);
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
        ThreadHeapScope05943280 scope(D_5943280[0].get());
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
 * id 0x9a), the members empty; then the two skins' models and skeletons and
 * the three characters' names, the characters' stands put into the locked
 * table, and the pool made with its bit 1 cleared when it was made
 * (0x7eb4af). The class's initialise step is another function, FUN_007ec700,
 * which the game's start calls (0x1ddcfa). */
// NONMATCHING: 476/522, 2455 B equal: &table570 and &pool2e98 are values of
// the entry block, shared with the members' constructors (EarlyCSE); the base
// forms each where the calls first use it (0x7eb34e, 0x7eb4a1)
Object016ae088::Object016ae088(const Name &name)
    : Object016c81c0(name, 0xffe0c0a0, 9, 0x9a), name98("PhysicsRelation", false),
      defValue("default", false), playingCharaNum(0), playable(1), forcePlayable(0), unknown2e78(0),
      unknown2e7c(0), unknown2e80(0), cmdToScript(0), setupByScript(0), isBoyAnimePlaying(0),
      flags(0), dbgFlags(0)
{
    Arico_MshName = Name("game/objects/chara/skin/condorA/condorE_model");
    Arico_SklName = Name("game/objects/chara/skin/condorA/condorE_skeleton");
    Soldier_MshName = Name("game/objects/chara/skin/soldierA/soldierA_model");
    Soldier_SklName = Name("game/objects/chara/skin/soldierA/soldierA_skeleton");
    name2e38 = Name("Player");
    name2e3c = Name("Condor");
    name2e40 = Name("Arico");
    FUN_007f3430(&table570, name2e38.string(), Name("B_stand"));
    FUN_007f3430(&table570, name2e3c.string(), Name("c_stand"));
    FUN_007f3430(&table570, name2e40.string(), Name("c_stand"));
    if (pool2e98.make(0, 0))
        pool2e98.get()->flags &= ~2;
}
