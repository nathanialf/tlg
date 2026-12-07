/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b2930.h"

/* the arrays' destructor is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template Array05943280<Ref00503fb0<Object016b9108>>::~Array05943280();

/* derived names: the array of counted references an entry of the table
 * holds at +0x10 (deleted through its destructor 0x134f620, then operator
 * delete) */
typedef Array05943280<Ref00503fb0<Object016b9108>> List00c1c0e0; /* derived name */

/* derived name: the destructor: every entry's array emptied (each
 * reference released, the count cleared) and deleted, the table emptied;
 * the table's own destructor follows */
Table00c1c0e0::~Table00c1c0e0()
{
    for (unsigned long i = 0; i < 0x80; ++i) {
        for (Entry01343090 *entry = buckets[i]; entry; entry = entry->next) {
            List00c1c0e0 *list = static_cast<List00c1c0e0 *>(entry->unknown10);
            if (list) {
                list->removeAll();
                delete list;
            }
        }
    }
    FUN_01343090();
}
