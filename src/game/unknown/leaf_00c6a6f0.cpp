/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c6a6f0.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* the references' destructor likewise */
extern template Array05943280<Ref00503fb0<Object016b9108>>::~Array05943280();

/* the emptying of the table of numbers likewise (FUN_013a9fe0,
 * leaf_00206580.cpp) */
extern template void Table00205f60<u32, 4096>::clear();

/* derived name: everything the object holds emptied: the numbers, the block
 * given back, the tree deleted, the arrays emptied, and the lists of the
 * table's entries deleted before the table is emptied */
void FUN_00c6a6f0(Object00c6a6f0 *object)
{
    object->numbers.clear();
    object->block.release();
    delete object->root;
    object->root = 0;
    object->unknown8038 = 0;
    object->references.clear(0);
    object->unknown8060.clear();
    if (object->table.count) {
        for (unsigned long i = 0; i < 0x80; ++i) {
            for (Table01343090::Entry *entry = object->table.buckets[i]; entry;
                 entry = entry->next) {
                Link00c6a6f0 *link = static_cast<Link00c6a6f0 *>(entry->value);
                while (link) {
                    Link00c6a6f0 *next = link->next;
                    delete link;
                    link = next;
                }
            }
        }
        object->table.clear();
    }
    object->unknown8498.clear();
    object->unknown84b0.clear();
}

/* derived name: the destructor: everything emptied (FUN_00c6a6f0), then
 * the members destroyed, last first; the tree at +0x0 is not deleted
 * (called by FUN_00d44e50) */
Object00c6a6f0::~Object00c6a6f0()
{
    FUN_00c6a6f0(this);
}
