/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6fa0.h"
#include "tlg_game_object016b6fe8.h"

/* derived names: slot 1 of the vtable at 0x16b6fa0 (Object016b6fa0, its
 * pointer at 0x16b6fb8), the object itself not read: the table at +0x78 of
 * the other object emptied, then for each name of its array at +0x30 (the
 * count read once) the index appended to the name's entry: found (the
 * value's place formed in the walk's found exit, `add r14, 8` at
 * 0xb85168), else an entry taken from the table's pool and tested (`test
 * r15, r15` at 0xb85258: none leaves no place), its hash and name set, its
 * value made again (the stores at +0x8 to +0x1c after the name's
 * assignment, the heap's index read again) and put at the head of its
 * bucket and counted (0xb852f9..0xb85307) */
void Object016b6fa0::FUN_00b85030(Object016b6fe8 *object)
{
    NameTable<Entry00b84d10, 32> &table = object->table78;
    table.clear();
    const unsigned count = object->names30.size();
    for (unsigned i = 0; i < count; ++i) {
        const Name &name = object->names30.at(i);
        const unsigned hash = name.index;
        Array002e2940<int> *indices = table.findValue(hash);
        if (!indices) {
            Entry00b84d10 *entry = table.take();
            if (entry) {
                entry->hash = hash;
                entry->name = name;
                new (&entry->value) Array002e2940<int>;
                indices = &entry->value;
                entry->next = table.buckets[hash % 32];
                table.buckets[hash % 32] = entry;
                ++table.count;
            }
        }
        indices->pushOwned(i);
    }
}
