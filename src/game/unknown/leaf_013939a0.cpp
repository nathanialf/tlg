/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cefb0.h"

/* derived names: slot 5 of the vtable at 0x16cefb0 (its pointer at
 * 0x16cefe8) and, through the thunk 0x1393780 (this - 0x28), the one slot
 * of the base at +0x28: with both fields at +0x58 and +0x60 set, walks each
 * record's list of the variant the records do not choose, from the record's
 * start: each element of the table's source it names is marked (1 at
 * +0x2c4), and the last one's direction, normalised (0 when it is shorter
 * than the epsilon), is kept at +0x90 with its fourth word. */
void Object016cefb0::FUN_013939a0()
{
    if (!unknown60 || !unknown58)
        return;
    unsigned count = records()->records.size();
    if (!count)
        return;
    Entry0137c090 *elements = records()->table->source;
    for (unsigned i = 0; i < count; ++i) {
        const Record016cf9f8 &record = records()->records.at(i);
        const Array05943280<unsigned> &list = record.list(records()->variant ^ 1);
        unsigned size = list.size();
        const unsigned *indices = list.begin();
        for (unsigned j = record.cursor.start; j < size; ++j) {
            Entry0137c090 *element = &elements[indices[j]];
            if (!element)
                continue;
            if (j == size - 1)
                direction.setNormalized(element->direction);
            element->unknown2c4 = 1;
        }
    }
}
