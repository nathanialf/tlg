/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c14000.h"

void FUN_00c140b0(Object00c14000 *object, unsigned index); /* derived name; not traced */
void FUN_00c14490(Object00c14000 *object, unsigned index); /* derived name; not traced */

/* derived names: each entry with mark 1 handed to FUN_00c140b0 and the mark
 * cleared, then each with mark 2 to FUN_00c14490 likewise, each pass only
 * once */
void FUN_00c14000(Object00c14000 *object) /* derived name */
{
    if (!object->first) {
        for (unsigned i = 0; i < object->count; ++i) {
            if (object->marks[i] & 1) {
                FUN_00c140b0(object, i);
                object->marks[i] &= ~1;
            }
        }
        object->first = 1;
    }
    if (!object->second) {
        for (unsigned i = 0; i < object->count; ++i) {
            if (object->marks[i] & 2) {
                FUN_00c14490(object, i);
                object->marks[i] &= ~2;
            }
        }
        object->second = 1;
    }
}
