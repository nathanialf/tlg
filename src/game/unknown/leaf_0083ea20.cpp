/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"

extern Type00503fb0 *D_581b510; /* derived name: the "GameObjectExt" component's type */

/* derived names: slot 47 of the class at 0x16aed28 (FUN_0083ea20): with 0
 * and entries in the table, under its lock, each entry's name kept (the name
 * assigned, released after the walk) and, for an entry whose value is above
 * zero, the GameObjectExt the name names handed to slot 46 with 1; then the
 * table emptied and the lock given back. Always: the count at +0x558 and the
 * contacts cleared. */
// NONMATCHING: 38/227 single unit, 952 bytes for 946 (round 1854E, 2 compiles); every instruction the
// base's but registers and three places: (1) the count's test: the base loads it and tests the
// register (`mov eax, [r14+0x4e8]; test eax, eax` at 0x83ea4a), here `cmp dword [r12+0x4e8], 0`
// (a second use of the load or a block between them in the base, not found); (2) the iterator's
// first bucket search is a pointer stepped by 8 in the base (`lea rax, [r14+0x2d0]` at 0x83eb28,
// `add rax, 8`), an index scaled into the address here (LSR's choice; the second search is the
// base's); (3) the wait loop's registers (noted class) and the unlock's address reload placed
// after the count's clear in the base. `this` sits in r12 here, r14 in the base.
void Object016aed28::slot47(int keep)
{
    if (!keep && table.size()) {
        lock.lock();
        NameTable<Entry016aed28, 64>::Iterator each(table);
        for (Name name; Entry016aed28 *entry = each.next();) {
            name = entry->name;
            if (entry->value <= 0.0f)
                continue;
            GameObjectExt *object = findNamedInLine<GameObjectExt>(name, D_581b510);
            slot46(1, object);
        }
        table.clear();
        lock.unlock();
    }
    unknown558 = 0;
    clearContacts();
}
