/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0888.h"
#include "tlg_game_object016b06b0.h"

/* derived name: the two objects of an Object016b06b0 shown under its name,
 * the first with flags 0x36, the second with 4, or with 0x14 when there is
 * no first. The first argument is not read. */
void FUN_008f2a40(void *owner, Object016b06b0 *object) /* derived name */
{
    if (!object)
        return;
    unsigned flags = 0x14;
    if (Object008f3ab0 *first = object->held40.get()) {
        first->show(0x36, object->name);
        flags = 4;
    }
    if (Object008f3ab0 *second = object->held48.get())
        second->show(flags, object->name);
}
