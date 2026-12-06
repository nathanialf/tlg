/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"

/* derived names: a value held in an entry of the map below, its index at
 * +0xc (the slot of the array FUN_00cb89b0 fills); the rest is not traced */
struct Value00cb89b0 { /* derived name */
    u8 unknown0[0xc];
    int index; /* +0xc */
    u8 unknown10[0x18];
};

/* derived names: a hash map of those values: the buckets' entries chained
 * at +0x30, the buckets at +0x38 counted at +0x40, the number of entries
 * at +0x58. Its owner is not traced (FUN_00cb6720, FUN_00e81fb0 and
 * FUN_00e82150 call FUN_00cb89b0). */
struct Map00cb89b0 { /* derived name */

    struct Entry {
        u8 unknown0[0x8];
        Value00cb89b0 value; /* +0x8 */
        Entry *next;         /* +0x30 */
    };

    /* walks every entry, bucket by bucket; the walk has moved on before
     * the entry it gave is used (tlg_game_registry00cb8240.h's) */
    class Iterator
    {
      public:
        Iterator(const Map00cb89b0 *owner) : map(owner), entry(0), bucket(0)
        {
            nextBucket();
        }

        bool done() const
        {
            return entry == 0;
        }

        Value00cb89b0 *next()
        {
            Entry *current = entry;
            entry = current->next;
            if (!entry)
                nextBucket();
            return &current->value;
        }

      private:
        void nextBucket()
        {
            while (bucket < map->bucketCount) {
                entry = map->buckets[bucket++];
                if (entry)
                    break;
            }
        }

        const Map00cb89b0 *map;
        Entry *entry;
        unsigned bucket;
    };

    u8 unknown0[0x38];
    Entry **buckets;      /* +0x38 */
    unsigned bucketCount; /* +0x40 */
    u8 unknown44[0x14];
    unsigned count; /* +0x58 */
};

// NONMATCHING: FUN_00cb89b0: 39/80 single-unit, the same 258 bytes: the first bucket scan (the
// iterator's constructor) exits straight to the end when the buckets run out, where the base keeps
// the entry in rcx from `xor ecx, ecx` and tests it after both exits (`test rcx, rcx; je` at
// 0xcb8a54, the found exit testing it again); the scan in next() is the base's (`xor edx, edx` on
// running out). `while (!entry && bucket < count)` in both scans is worse (274 bytes). Next: a
// constructor scan whose exits meet in one block before the test, unthreaded.
/* derived name: the map's values listed by their indices: the array made
 * as long as the map holds entries, then each entry's value put at its
 * index */
void FUN_00cb89b0(const Map00cb89b0 *self,
                  Array05943280<Value00cb89b0 *> *values) /* derived name */
{
    const unsigned count = self->count;
    values->setSize(count);
    if (!count)
        return;
    for (Map00cb89b0::Iterator it(self); !it.done();) {
        Value00cb89b0 *value = it.next();
        values->at(value->index) = value;
    }
}
