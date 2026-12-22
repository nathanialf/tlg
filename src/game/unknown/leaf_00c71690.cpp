/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00c71690.h"

/* FUN_00c71690: the lists made empty in order, then the block */
Record00c71690::Record00c71690()
    : unknown100(0), unknown108(0), unknown110(0), name118(), size(0), unknown540(0)
{
}

/* FUN_00c718e0: emptied, then the members */
Record00c71690::~Record00c71690()
{
    clear();
}

/* FUN_00c71cf0: the lists released, the places after each name's first
 * deleted, then the table emptied and the size cleared */
void Record00c71690::clear()
{
    unknown108 = 0;
    unknown110 = 0;
    names0.array.removeAll();
    names0.array.freeBlock();
    names0.unknown18 = 0;
    names20.array.removeAll();
    names20.array.freeBlock();
    names20.unknown18 = 0;
    names40.array.removeAll();
    names40.array.freeBlock();
    names40.unknown18 = 0;
    objects60.array.release();
    objects60.unknown18 = 0;
    objects80.array.release();
    objects80.unknown18 = 0;
    objectsA0.array.release();
    objectsA0.unknown18 = 0;
    objectsC0.array.release();
    objectsC0.unknown18 = 0;
    namesE0.array.removeAll();
    namesE0.array.freeBlock();
    namesE0.unknown18 = 0;
    if (places.size()) {
        {
            NameTable<Entry00c7abc0, 128>::Iterator each(places);
            Name name;
            while (Entry00c7abc0 *entry = each.next()) {
                name = entry->name;
                const Name key(name);
                Place00c781c0 *first = entry->value;
                Place00c781c0 *place = first->next;
                while (place) {
                    Place00c781c0 *next = place->next;
                    delete place;
                    place = next;
                }
                first->next = 0;
            }
        }
        places.clear();
    }
    size = 0;
}
