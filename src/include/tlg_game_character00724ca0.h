/* src/include/tlg_game_character00724ca0.h: the objects a character (the
 * type D_5814e08 points to) keeps by name, as FUN_00724ca0 finds them
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CHARACTER00724CA0_H
#define TLG_GAME_CHARACTER00724CA0_H

#include "tlg_game_creation.h"
#include "tlg_game_hash00c6a3b0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"

/* an object kept under a name: the name, lookup3's hash of it, the
 * reference and the next entry of the bucket. 0x20 bytes. */
struct Kept00724ca0 {                        /* derived name */
    const char *name;                        /* +0x0 */
    unsigned hash;                           /* +0x8 */
    AtomicRef0045c470<Object016b9108> value; /* +0x10 */
    Kept00724ca0 *next;                      /* +0x18 */
};

/* a table of objects kept by name: 128 buckets, the hash's low 7 bits, and
 * a lock held while an entry is moved to its bucket's front. The character
 * holds one at +0x6a0, the holder FUN_00404620 reads another. */
class KeptTable00724ca0 /* derived name */
{
  public:
    /* the entry of the name (lookup3 over the string) moved to its bucket's
     * front under the lock when it is not there already, its object taken by
     * a reference held over the return; null for a null name, an empty
     * table or no entry */
    inline Object016b9108 *find(const char *name) /* derived name */
    {
        AtomicRef0045c470<Object016b9108> found;
        if (!name)
            return 0;
        bool missing = true;
        if (count != 0) {
            HashState00c6a3b0 state;
            state.a = state.b = state.c = 0xdeadbeef;
            FUN_00c6a3b0(&state, reinterpret_cast<const u32 *>(name), strlen(name));
            const unsigned hash = finalHash(state);
            const unsigned bucket = hash & 0x7f;
            Kept00724ca0 *previous = 0;
            for (Kept00724ca0 *entry = buckets[bucket]; entry;
                 previous = entry, entry = entry->next) {
                if (entry->hash == hash && sameName(entry->name, name)) {
                    if (previous) {
                        lock.lock();
                        previous->next = entry->next;
                        entry->next = buckets[bucket];
                        buckets[bucket] = entry;
                        lock.unlock();
                    }
                    found = entry->value;
                    missing = false;
                    break;
                }
            }
        }
        return missing ? 0 : found.get();
    }

  private:
    /* two names compared as strcmp does, the same pointer equal at once */
    static bool sameName(const char *a, const char *b) /* derived name */
    {
        if (a == b)
            return true;
        while (*a && *a == *b) {
            ++a;
            ++b;
        }
        return *a == *b;
    }

    u8 unknown0[0x10];
    Lock059458a4 lock;          /* +0x10 */
    Kept00724ca0 *buckets[128]; /* +0x18 */
    int count;                  /* +0x418 */
};

class Character00724ca0 : public Object016b9108 /* derived name */
{
  public:
    /* the object kept under a name, null for none (leaf_00724ca0.cpp) */
    Object016b9108 *FUN_00724ca0(const char *name); /* derived name */

    u8 unknown24[0x67c];
    KeptTable00724ca0 kept; /* +0x6a0 */
    u8 unknownac0[0x10];
    /* +0xad0: taken around FUN_00725050 by the script function
     * FUN_007d6590 (`lock cmpxchg [rcx+0xad0]` at 0x7d67f2) and around
     * FUN_007251f0 by FUN_007d6b30 (0x7d6ddf) */
    Lock059458a4 lockad0;
    u8 unknownad4[0x4fdc];
    int unknown5ab0; /* +0x5ab0: 1 once the three below are set (FUN_007251f0) */
    u8 unknown5ab4[0x4];
    /* +0x5ab8, +0x5ac0, +0x5ac8: a pair of nodes and a name FUN_007251f0
     * sets for the script function FUN_007d6b30 */
    AtomicRef0045c470<Object016b9108> unknown5ab8;
    AtomicRef0045c470<Object016b9108> unknown5ac0;
    Name unknown5ac8;
    u8 unknown5acc[0x74];
    int pairSet; /* +0x5b40: 1 once the pair is set (FUN_00725050) */
    u8 unknown5b44[0x4];
    /* +0x5b48, +0x5b50: the pair of nodes FUN_00725050 sets; each node's
     * class is one over the reference's (`cmp rsi, rbx` at 0x725094, the
     * argument first) */
    AtomicRef0045c470<Object016b9108> first;  /* +0x5b48 */
    AtomicRef0045c470<Object016b9108> second; /* +0x5b50 */
};

/* the holder FUN_00404620 reads, at +0x38 of the game's record */
struct Holder00404620 { /* derived name */
    u8 unknown0[0x8f0];
    KeptTable00724ca0 *kept; /* +0x8f0 */
};

extern Type00503fb0 *D_5814e08; /* derived name: the character's type */

/* the object when it is a character (its type D_5814e08 or one derived from
 * it), else null: the script functions' cast of their first argument
 * (FUN_007d6590 at 0x7d6650 and FUN_007d6b30 at 0x7d6bf0:
 * a second walk after the test's, its flag choosing null) */
static inline Character00724ca0 *castCharacter(Object016b9108 *object) /* derived name */
{
    return isA(object, D_5814e08) ? static_cast<Character00724ca0 *>(object) : 0;
}

#endif
