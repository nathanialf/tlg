/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"

extern Type00503fb0 *D_581b510; /* derived name: the "GameObjectExt" component's type */

/* derived names: slot 47 of the class at 0x16aed28 (FUN_0083ea20): with 0
 * and entries in the table, under its lock, each entry's name kept (the name
 * assigned, released after the walk) and, for an entry whose value is above
 * zero, the GameObjectExt the name names handed to slot 46 with 1; then the
 * table emptied and the lock given back. Always: the count at +0x558 and the
 * kept transform cleared. */
void Object016aed28::slot47(int keep)
{
    const u32 count = table.size();
    if (!keep && count) {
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
    clearJudgedMatrix();
}
