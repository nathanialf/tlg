/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba730.h"

/* derived names: the object's place in the table, under its lock: the
 * entry that holds it, its count raised (the found index tested again,
 * 0xb88889); else the first free entry, given it with a count of 1; else
 * a new entry at the end while there are fewer than 0x400 */
int Record00d4d6b0::FUN_00b88760(const void *object)
{
    lock.lock();
    int index = -1;
    for (unsigned i = 0; i < count; ++i) {
        if (entries[i].object == object) {
            ++entries[i].count;
            index = i;
            break;
        }
    }
    if (index < 0) {
        for (unsigned i = 0; i < count; ++i) {
            if (!entries[i].object) {
                entries[i].count = 1;
                entries[i].object = object;
                index = i;
                break;
            }
        }
        if (index < 0 && count < 0x400) {
            index = count++;
            entries[index].count = 1;
            entries[index].object = object;
        }
    }
    lock.unlock();
    return index;
}

/* derived names: a user taken off the index's entry under the lock (none
 * for a negative index, tested before the lock), the entry cleared when
 * its last user is gone */
void FUN_00b88940(Record00d4d6b0 *record, int index)
{
    if (index < 0)
        return;
    record->lock.lock();
    Record00d4d6b0::Entry &entry = record->entries[index];
    if (--entry.count == 0) {
        entry.count = 0;
        entry.object = 0;
    }
    record->lock.unlock();
}
