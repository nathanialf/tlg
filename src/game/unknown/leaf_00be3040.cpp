/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: the object FUN_00be3040 keys its record by: its name at
 * +0x24 (not traced further; 14 callers) */
struct Key00be3040 { /* derived name */
    u8 unknown0[0x24];
    Name name; /* +0x24 */
};

/* derived names: an array with a word of its own after it (stored 0 by the
 * constructor, in the array's tail) */
struct List00be3040 : Array05943280<void *> { /* derived name */

    List00be3040() : unknown14(0) {}

    unsigned unknown14; /* +0x14 */
};

/* derived names: the record made for a key: a word and two lists, 0x38
 * bytes */
struct Record00be3040 { /* derived name */

    Record00be3040() : unknown0(0) {}

    int unknown0;        /* +0x0 */
    List00be3040 list8;  /* +0x8 */
    List00be3040 list20; /* +0x20 */
};

/* derived names: an entry of the map: the key's name index as its hash,
 * the key's name held, the record and the next entry of the bucket */
struct Entry00be3040 {     /* derived name */
    u32 hash;              /* +0x0 */
    Name name;             /* +0x4 */
    Record00be3040 *value; /* +0x8 */
    Entry00be3040 *next;   /* +0x10 */
};

typedef NameTable<Entry00be3040, 512> Map00be3040; /* derived name */

/* derived name: the record's lists filled for the key (0xbe2e80, not
 * written) */
void FUN_00be2e80(Key00be3040 *key, Record00be3040 *record, void *argument);

/* derived name: a key's record made once: nothing when the map holds the
 * key's name; else a new record added under it and filled */
// NONMATCHING: 4 compiles (round 1443D), in a mini with leaf_0139e0d0.cpp (currentHeapIndex inlined),
// 139 instructions against 152: the lookup (findByHash), the record made in memory from operator new
// called as a function (the key's index read again after it, 0xbe311d, as in the base), the table's
// allocate() and add() are the base's in kind; left: (1) the thread's heap read once for both lists
// here through `__tls_get_addr`, twice in the base through `fs:[0]` (the module's TLS model, not this
// unit's); (2) the block's link loop: the base tests the count less one inside (`dec; je`) with the
// last index 0 on that path, and forms the entry's next address on both paths (`lea rdi, [r14+0x10]`)
void FUN_00be3040(Key00be3040 *key, Map00be3040 *map, void *argument)
{
    if (map->findByHash(key->name.index))
        return;
    void *memory = operator new(sizeof(Record00be3040));
    Record00be3040 *record = new (memory) Record00be3040;
    map->add(key->name, key->name.index)->value = record;
    FUN_00be2e80(key, record, argument);
}
