/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c14000.h"

void FUN_00c140b0(Object00c14000 *object, unsigned index); /* derived name; not traced */

/* derived names: an entry of the second table set: the entry marked 4, and
 * each later entry whose parent is so marked marked 4 too (its mark 1 first
 * handed to FUN_00c140b0 and cleared, the first pass then to run again);
 * then each later entry marked 4 has the mark changed to 2, the entry's own
 * mark 4 is cleared, the value copied in, its mark made 1 and the first
 * pass to run again */
void FUN_00c14720(Object00c14000 *object, unsigned index, const Entry00c14000 &value)
{
    object->marks[index] |= 4;
    for (unsigned i = index + 1; i < object->count; ++i) {
        if (object->marks[object->parents.at(i)] & 4) {
            if (object->marks[i] & 1) {
                FUN_00c140b0(object, i);
                object->marks[i] &= ~1;
            }
            object->marks[i] |= 4;
            object->first = 0;
        }
    }
    for (unsigned i = index + 1; i < object->count; ++i) {
        if (object->marks[i] & 4)
            object->marks[i] = (object->marks[i] & ~6) | 2;
    }
    object->marks[index] &= ~4;
    object->entries40[index] = value;
    object->marks[index] = 1;
    object->first = 0;
}
