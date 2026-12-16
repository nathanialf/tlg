/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_libc.h"
#include "tlg_game_map00be3040.h"

/* derived name: the record's lists filled for the key (0xbe2e80, not
 * written) */
void FUN_00be2e80(Object016c7fb0 *key, Record00be3040 *record, void *argument);

/* derived name: a key's record made once: nothing when the map holds the
 * key's name; else a new record added under it and filled */
// NONMATCHING: 4 compiles (round 1443D), in a mini with leaf_0139e0d0.cpp (currentHeapIndex inlined),
// 139 instructions against 152: the lookup (findByHash), the record made in memory from operator new
// called as a function (the key's index read again after it, 0xbe311d, as in the base), the table's
// allocate() and add() are the base's in kind; left: (1) the thread's heap read once for both lists
// here through `__tls_get_addr`, twice in the base through `fs:[0]` (the module's TLS model, not this
// unit's); (2) the block's link loop: the base tests the count less one inside (`dec; je`) with the
// last index 0 on that path, and forms the entry's next address on both paths (`lea rdi, [r14+0x10]`)
void FUN_00be3040(Object016c7fb0 *key, Map00be3040 *map, void *argument)
{
    if (map->findByHash(key->animName.index))
        return;
    void *memory = operator new(sizeof(Record00be3040));
    Record00be3040 *record = new (memory) Record00be3040;
    map->add(key->animName, key->animName.index)->value = record;
    FUN_00be2e80(key, record, argument);
}
