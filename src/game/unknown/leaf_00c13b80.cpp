/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object00c14000.h"

/* sets the reference at +0x10 of the object (a compare-and-swap loop) and
 * more with the third argument; not traced */
void FUN_00c13de0(Object00c14000 *object, void *value, void *third); /* derived name */

/* derived names: FUN_00c13b80 hands its second argument to FUN_00c13de0
 * with a null value; then, unless the last argument is set, copies the
 * object's count of entries into the table of the mode (2: +0x40, the
 * second pass marked done, every entry marked 1 and the first pass to run;
 * 1: +0x38, the first pass done, every entry marked 2 and the second pass to
 * run) and runs the passes (FUN_00c14000); any other mode copies nothing.
 * Called by FUN_00719c40. */
void FUN_00c13b80(Object00c14000 *object, void *value, int mode, const Entry00c14000 *entries,
                  int keep)
{
    FUN_00c13de0(object, 0, value);
    if (keep)
        return;
    if (mode == 1) {
        memcpy(object->entries38, entries, object->count * sizeof(Entry00c14000));
        object->first = 1;
        for (unsigned i = 0; i < object->count; ++i)
            object->marks[i] = 2;
        object->second = 0;
    } else if (mode == 2) {
        memcpy(object->entries40, entries, object->count * sizeof(Entry00c14000));
        object->second = 1;
        for (unsigned i = 0; i < object->count; ++i)
            object->marks[i] = 1;
        object->first = 0;
    } else {
        return;
    }
    FUN_00c14000(object);
}
